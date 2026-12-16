      * ==================================================================
      * COPYBOOK : BORH05QX - APAC1HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH05QX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(16).
           05  BORH-CONTACT-EMAIL         PIC X(80).
           05  BORH-REMARKS               PIC X(120).
           05  BORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORH-EXPIRY-DATE           PIC 9(8).
           05  BORH-EXPIRY-DATE-R REDEFINES BORH-EXPIRY-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-QUANTITY              PIC S9(9) COMP.
           05  BORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORH-TREATY-REF            PIC X(12).
           05  BORH-SETTLEMENT-DATE       PIC 9(8).
           05  BORH-SETTLEMENT-DATE-R REDEFINES BORH-SETTLEMENT-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-STATUS-CODE           PIC X(3).
           05  BORH-CANCELLED-FLAG        PIC X.
           05  BORH-LINE-COUNT            PIC S9(9) COMP.
           05  BORH-EFFECTIVE-DATE        PIC 9(8).
           05  BORH-EFFECTIVE-DATE-R REDEFINES BORH-EFFECTIVE-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-FILLER          PIC X(25).
