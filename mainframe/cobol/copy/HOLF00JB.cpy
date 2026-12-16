      * ==================================================================
      * COPYBOOK : HOLF00JB - FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF00JB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(10).
           05  HOLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-LIEN-FLAG             PIC X.
           05  HOLF-CARGO-CLASS           PIC X(4).
           05  HOLF-TREATY-REF            PIC X(12).
           05  HOLF-LINE-COUNT            PIC S9(9) COMP.
           05  HOLF-PRIORITY              PIC S9(9) COMP.
           05  HOLF-SURVEYOR-REF          PIC X(12).
           05  HOLF-CONTACT-EMAIL         PIC X(80).
           05  HOLF-SETTLEMENT-DATE       PIC 9(8).
           05  HOLF-SETTLEMENT-DATE-R REDEFINES HOLF-SETTLEMENT-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-CREATED-BY            PIC X(12).
           05  HOLF-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLF-INSURED-NAME          PIC X(60).
           05  HOLF-FILLER          PIC X(39).
