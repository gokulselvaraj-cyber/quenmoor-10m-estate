      * ==================================================================
      * COPYBOOK : RETB03Z8 - BALTIC BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB03Z8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(10).
           05  RETB-EFFECTIVE-DATE        PIC 9(8).
           05  RETB-EFFECTIVE-DATE-R REDEFINES RETB-EFFECTIVE-DATE.
               10  RETB-YYYY  PIC 9(4).
               10  RETB-MM    PIC 99.
               10  RETB-DD    PIC 99.
           05  RETB-PERIL-CODE            PIC X(4).
           05  RETB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-QUANTITY              PIC S9(9) COMP.
           05  RETB-CANCELLED-FLAG        PIC X.
           05  RETB-PORT-OF-LOADING       PIC X(5).
           05  RETB-FILLER          PIC X(36).
