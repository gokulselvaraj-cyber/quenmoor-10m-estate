      * ==================================================================
      * COPYBOOK : INCP02FP - NORDIC PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP02FP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(12).
           05  INCP-PRIORITY              PIC S9(9) COMP.
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-CURRENCY-CODE         PIC X(3).
           05  INCP-PORT-OF-LOADING       PIC X(5).
           05  INCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-EFFECTIVE-DATE        PIC 9(8).
           05  INCP-EFFECTIVE-DATE-R REDEFINES INCP-EFFECTIVE-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-CONTACT-EMAIL         PIC X(80).
           05  INCP-FILLER          PIC X(29).
