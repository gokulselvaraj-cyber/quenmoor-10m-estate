      * ==================================================================
      * COPYBOOK : SURP02A4 - NORDIC PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP02A4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-PORT-OF-LOADING       PIC X(5).
           05  SURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-QUANTITY              PIC S9(9) COMP.
           05  SURP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-STATUS-CODE           PIC X(3).
           05  SURP-INSURED-NAME          PIC X(60).
           05  SURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURP-BROKER-REF            PIC X(14).
           05  SURP-LINE-COUNT            PIC S9(9) COMP.
           05  SURP-CANCELLED-FLAG        PIC X.
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-FILLER          PIC X(20).
