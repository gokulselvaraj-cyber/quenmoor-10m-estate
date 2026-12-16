      * ==================================================================
      * COPYBOOK : INSI000F - INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI000F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(31).
