      * ==================================================================
      * COPYBOOK : JOUO037Q - IBERIA OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO037Q.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-STATUS-CODE           PIC X(3).
           05  JOUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUO-CONTACT-EMAIL         PIC X(80).
           05  JOUO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUO-CURRENCY-CODE         PIC X(3).
           05  JOUO-APPROVED-FLAG         PIC X.
           05  JOUO-EXPIRY-DATE           PIC 9(8).
           05  JOUO-EXPIRY-DATE-R REDEFINES JOUO-EXPIRY-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-COUNTRY-CODE          PIC X(2).
           05  JOUO-LIEN-FLAG             PIC X.
           05  JOUO-VOYAGE-REF            PIC X(16).
           05  JOUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUO-FILLER          PIC X(30).
