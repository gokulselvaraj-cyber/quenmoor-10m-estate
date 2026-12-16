      * ==================================================================
      * COPYBOOK : RATB00T4 - EMEA BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB00T4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(10).
           05  RATB-STATUS-CODE           PIC X(3).
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATB-TREATY-REF            PIC X(12).
           05  RATB-QUANTITY              PIC S9(9) COMP.
           05  RATB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATB-EXPIRY-DATE           PIC 9(8).
           05  RATB-EXPIRY-DATE-R REDEFINES RATB-EXPIRY-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-FILLER          PIC X(32).
