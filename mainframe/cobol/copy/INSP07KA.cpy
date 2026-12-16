      * ==================================================================
      * COPYBOOK : INSP07KA - IBERIA1PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP07KA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-FILLER          PIC X(26).
