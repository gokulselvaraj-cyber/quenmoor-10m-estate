      * ==================================================================
      * COPYBOOK : CLAF02N1 - NORDIC FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF02N1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-SETTLEMENT-DATE       PIC 9(8).
           05  CLAF-SETTLEMENT-DATE-R REDEFINES CLAF-SETTLEMENT-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-SURVEYOR-REF          PIC X(12).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-CANCELLED-FLAG        PIC X.
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-CONTACT-EMAIL         PIC X(80).
           05  CLAF-FILLER          PIC X(29).
