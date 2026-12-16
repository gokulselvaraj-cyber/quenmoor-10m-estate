      * ==================================================================
      * COPYBOOK : ALLI059Y - EMEA1INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI059Y.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(10).
           05  ALLI-EFFECTIVE-DATE        PIC 9(8).
           05  ALLI-EFFECTIVE-DATE-R REDEFINES ALLI-EFFECTIVE-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLI-CONTACT-EMAIL         PIC X(80).
           05  ALLI-APPROVED-FLAG         PIC X.
           05  ALLI-CREATED-TS            PIC X(26).
           05  ALLI-PORT-OF-LOADING       PIC X(5).
           05  ALLI-CREATED-BY            PIC X(12).
           05  ALLI-QUANTITY              PIC S9(9) COMP.
           05  ALLI-TREATY-REF            PIC X(12).
           05  ALLI-FILLER          PIC X(38).
