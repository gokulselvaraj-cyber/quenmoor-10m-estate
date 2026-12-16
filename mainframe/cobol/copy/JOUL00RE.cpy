      * ==================================================================
      * COPYBOOK : JOUL00RE - EMEA LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL00RE.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(16).
           05  JOUL-CREATED-TS            PIC X(26).
           05  JOUL-VOYAGE-REF            PIC X(16).
           05  JOUL-EXPIRY-DATE           PIC 9(8).
           05  JOUL-EXPIRY-DATE-R REDEFINES JOUL-EXPIRY-DATE.
               10  JOUL-YYYY  PIC 9(4).
               10  JOUL-MM    PIC 99.
               10  JOUL-DD    PIC 99.
           05  JOUL-BROKER-REF            PIC X(14).
           05  JOUL-REMARKS               PIC X(120).
           05  JOUL-QUANTITY              PIC S9(9) COMP.
           05  JOUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUL-FILLER          PIC X(18).
