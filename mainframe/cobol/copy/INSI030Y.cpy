      * ==================================================================
      * COPYBOOK : INSI030Y - IBERIA INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI030Y.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-FILLER          PIC X(26).
