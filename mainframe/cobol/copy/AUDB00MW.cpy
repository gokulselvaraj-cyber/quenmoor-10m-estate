      * ==================================================================
      * COPYBOOK : AUDB00MW - EMEA BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB00MW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(12).
           05  AUDB-LIEN-FLAG             PIC X.
           05  AUDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDB-STATUS-CODE           PIC X(3).
           05  AUDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDB-EXPIRY-DATE           PIC 9(8).
           05  AUDB-EXPIRY-DATE-R REDEFINES AUDB-EXPIRY-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDB-EFFECTIVE-DATE        PIC 9(8).
           05  AUDB-EFFECTIVE-DATE-R REDEFINES AUDB-EFFECTIVE-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-CREATED-TS            PIC X(26).
           05  AUDB-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDB-LINE-COUNT            PIC S9(9) COMP.
           05  AUDB-FILLER          PIC X(24).
