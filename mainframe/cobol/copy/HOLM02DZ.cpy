      * ==================================================================
      * COPYBOOK : HOLM02DZ - NORDIC MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM02DZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(16).
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-VOYAGE-REF            PIC X(16).
           05  HOLM-CREATED-TS            PIC X(26).
           05  HOLM-CURRENCY-CODE         PIC X(3).
           05  HOLM-APPROVED-FLAG         PIC X.
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-CARGO-CLASS           PIC X(4).
           05  HOLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLM-LIEN-FLAG             PIC X.
           05  HOLM-STATUS-CODE           PIC X(3).
           05  HOLM-FILLER          PIC X(39).
