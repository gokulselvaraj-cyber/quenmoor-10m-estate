      * ==================================================================
      * COPYBOOK : INSI01NG - APAC INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI01NG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-FILLER          PIC X(20).
