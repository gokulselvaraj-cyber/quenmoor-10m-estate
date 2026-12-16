      * ==================================================================
      * COPYBOOK : CESB054V - EMEA1BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB054V.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(16).
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-COUNTRY-CODE          PIC X(2).
           05  CESB-EXPIRY-DATE           PIC 9(8).
           05  CESB-EXPIRY-DATE-R REDEFINES CESB-EXPIRY-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-APPROVED-FLAG         PIC X.
           05  CESB-STATUS-CODE           PIC X(3).
           05  CESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESB-FILLER          PIC X(23).
