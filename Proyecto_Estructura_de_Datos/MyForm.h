#pragma once
#include <stack>
#include <string>

namespace ProyectoEstructuraDeDatos {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    private:
        std::stack<std::string>* pilaControl;

    private: System::Windows::Forms::Button^ btnSubA;
    private: System::Windows::Forms::Button^ btnSubB;
    private: System::Windows::Forms::Button^ btnReturn;
    private: System::Windows::Forms::ListBox^ listBoxPila;
    private: System::Windows::Forms::Label^ lblTitulo;
    private: System::Windows::Forms::Label^ lblEstado;

    public:
        MyForm(void)
        {
            InitializeComponent();
            pilaControl = new std::stack<std::string>();
            ActualizarVisualizador();
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
            delete pilaControl;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->btnSubA = (gcnew System::Windows::Forms::Button());
            this->btnSubB = (gcnew System::Windows::Forms::Button());
            this->btnReturn = (gcnew System::Windows::Forms::Button());
            this->listBoxPila = (gcnew System::Windows::Forms::ListBox());
            this->lblTitulo = (gcnew System::Windows::Forms::Label());
            this->lblEstado = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();
            // 
            // btnSubA
            // 
            this->btnSubA->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->btnSubA->Location = System::Drawing::Point(30, 80);
            this->btnSubA->Name = L"btnSubA";
            this->btnSubA->Size = System::Drawing::Size(150, 40);
            this->btnSubA->TabIndex = 0;
            this->btnSubA->Text = L"Llamar a Sub_A";
            this->btnSubA->UseVisualStyleBackColor = true;
            this->btnSubA->Click += gcnew System::EventHandler(this, &MyForm::btnSubA_Click);
            // 
            // btnSubB
            // 
            this->btnSubB->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->btnSubB->Location = System::Drawing::Point(30, 140);
            this->btnSubB->Name = L"btnSubB";
            this->btnSubB->Size = System::Drawing::Size(150, 40);
            this->btnSubB->TabIndex = 1;
            this->btnSubB->Text = L"Llamar a Sub_B";
            this->btnSubB->UseVisualStyleBackColor = true;
            this->btnSubB->Click += gcnew System::EventHandler(this, &MyForm::btnSubB_Click);
            // 
            // btnReturn
            // 
            this->btnReturn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->btnReturn->Location = System::Drawing::Point(30, 200);
            this->btnReturn->Name = L"btnReturn";
            this->btnReturn->Size = System::Drawing::Size(150, 40);
            this->btnReturn->TabIndex = 2;
            this->btnReturn->Text = L"Hacer Return (Pop)";
            this->btnReturn->UseVisualStyleBackColor = true;
            this->btnReturn->Click += gcnew System::EventHandler(this, &MyForm::btnReturn_Click);
            // 
            // listBoxPila
            // 
            this->listBoxPila->Font = (gcnew System::Drawing::Font(L"Consolas", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->listBoxPila->FormattingEnabled = true;
            this->listBoxPila->ItemHeight = 18;
            this->listBoxPila->Location = System::Drawing::Point(210, 80);
            this->listBoxPila->Name = L"listBoxPila";
            this->listBoxPila->Size = System::Drawing::Size(250, 202);
            this->listBoxPila->TabIndex = 3;
            // 
            // lblTitulo
            // 
            this->lblTitulo->AutoSize = true;
            this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->lblTitulo->Location = System::Drawing::Point(75, 25);
            this->lblTitulo->Name = L"lblTitulo";
            this->lblTitulo->Size = System::Drawing::Size(342, 24);
            this->lblTitulo->TabIndex = 4;
            this->lblTitulo->Text = L"Simulador de Pila de Control (LIFO)";
            // 
            // lblEstado
            // 
            this->lblEstado->AutoSize = true;
            this->lblEstado->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Italic, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->lblEstado->Location = System::Drawing::Point(210, 295);
            this->lblEstado->Name = L"lblEstado";
            this->lblEstado->Size = System::Drawing::Size(157, 15);
            this->lblEstado->TabIndex = 5;
            this->lblEstado->Text = L"Estado: Programa Principal";
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(490, 335);
            this->Controls->Add(this->lblEstado);
            this->Controls->Add(this->lblTitulo);
            this->Controls->Add(this->listBoxPila);
            this->Controls->Add(this->btnReturn);
            this->Controls->Add(this->btnSubB);
            this->Controls->Add(this->btnSubA);
            this->Name = L"MyForm";
            this->Text = L"Simulador de Llamadas - Estructura de Datos";
            this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
            this->ResumeLayout(false);
            this->PerformLayout();

        }

    private:
        void ActualizarVisualizador() {
            listBoxPila->Items->Clear();

            if (pilaControl->empty()) {
                listBoxPila->Items->Add("[ Pila Vacía - Main ]");
                lblEstado->Text = "Estado: Ejecutando Programa Principal (Main)";
                return;
            }

            std::stack<std::string> temp = *pilaControl;
            while (!temp.empty()) {
                String^ elemento = gcnew String(temp.top().c_str());
                listBoxPila->Items->Add(elemento);
                temp.pop();
            }

            lblEstado->Text = "Estado: Subprograma activo en el tope";
        }

    private: System::Void btnSubA_Click(System::Object^ sender, System::EventArgs^ e) {
        if (pilaControl->size() >= 5) {
            MessageBox::Show("¡Error de Desbordamiento (Stack Overflow)! La pila ha alcanzado su límite.", "Overflow", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        pilaControl->push("Sub_A (Dir_Retorno: 0x01A)");
        ActualizarVisualizador();
    }

    private: System::Void btnSubB_Click(System::Object^ sender, System::EventArgs^ e) {
        if (pilaControl->size() >= 5) {
            MessageBox::Show("¡Error de Desbordamiento (Stack Overflow)! La pila ha alcanzado su límite.", "Overflow", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        pilaControl->push("Sub_B (Dir_Retorno: 0x02B)");
        ActualizarVisualizador();
    }

    private: System::Void btnReturn_Click(System::Object^ sender, System::EventArgs^ e) {
        if (pilaControl->empty()) {
            MessageBox::Show("La pila ya está vacía. No se puede hacer Return desde Main.", "Aviso", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        pilaControl->pop();
        ActualizarVisualizador();
    }
    private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
    }
};
}

int main(array<System::String^>^ args) {
    System::Windows::Forms::Application::EnableVisualStyles();
    System::Windows::Forms::Application::SetCompatibleTextRenderingDefault(false);
    ProyectoEstructuraDeDatos::MyForm form;
    System::Windows::Forms::Application::Run(% form);
}