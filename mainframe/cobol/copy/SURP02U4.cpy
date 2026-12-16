      * ==================================================================
      * COPYBOOK : SURP02U4 - IBERIA PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP02U4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-COUNTRY-CODE          PIC X(2).
           05  SURP-LINE-COUNT            PIC S9(9) COMP.
           05  SURP-STATUS-CODE           PIC X(3).
           05  SURP-CURRENCY-CODE         PIC X(3).
           05  SURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURP-PRIORITY              PIC S9(9) COMP.
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-VESSEL-NAME           PIC X(40).
           05  SURP-LIEN-FLAG             PIC X.
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
