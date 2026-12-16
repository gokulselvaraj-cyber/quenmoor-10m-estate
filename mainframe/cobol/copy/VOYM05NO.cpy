      * ==================================================================
      * COPYBOOK : VOYM05NO - APAC1MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM05NO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(12).
           05  VOYM-STATUS-CODE           PIC X(3).
           05  VOYM-QUANTITY              PIC S9(9) COMP.
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYM-CREATED-TS            PIC X(26).
           05  VOYM-CREATED-BY            PIC X(12).
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYM-CARGO-CLASS           PIC X(4).
           05  VOYM-BROKER-REF            PIC X(14).
           05  VOYM-INSURED-NAME          PIC X(60).
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-FILLER          PIC X(28).
