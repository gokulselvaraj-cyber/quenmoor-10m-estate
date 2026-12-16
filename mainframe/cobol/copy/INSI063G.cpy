      * ==================================================================
      * COPYBOOK : INSI063G - APAC1INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI063G.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-FILLER          PIC X(20).
