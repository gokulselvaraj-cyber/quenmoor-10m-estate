      * ==================================================================
      * COPYBOOK : ENDH01HH - APAC HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH01HH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(16).
           05  ENDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDH-SURVEYOR-REF          PIC X(12).
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-CARGO-CLASS           PIC X(4).
           05  ENDH-SETTLEMENT-DATE       PIC 9(8).
           05  ENDH-SETTLEMENT-DATE-R REDEFINES ENDH-SETTLEMENT-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-TREATY-REF            PIC X(12).
           05  ENDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDH-APPROVED-FLAG         PIC X.
           05  ENDH-FILLER          PIC X(21).
