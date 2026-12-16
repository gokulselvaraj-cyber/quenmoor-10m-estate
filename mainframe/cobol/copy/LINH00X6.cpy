      * ==================================================================
      * COPYBOOK : LINH00X6 - EMEA HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH00X6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(12).
           05  LINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINH-EXPIRY-DATE           PIC 9(8).
           05  LINH-EXPIRY-DATE-R REDEFINES LINH-EXPIRY-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-INSURED-NAME          PIC X(60).
           05  LINH-CONTACT-EMAIL         PIC X(80).
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-BROKER-REF            PIC X(14).
           05  LINH-SETTLEMENT-DATE       PIC 9(8).
           05  LINH-SETTLEMENT-DATE-R REDEFINES LINH-SETTLEMENT-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-FILLER          PIC X(34).
