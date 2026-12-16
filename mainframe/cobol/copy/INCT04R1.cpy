      * ==================================================================
      * COPYBOOK : INCT04R1 - LEVANT TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT04R1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(10).
           05  INCT-PORT-OF-DISCHARGE     PIC X(5).
           05  INCT-BROKER-REF            PIC X(14).
           05  INCT-SETTLEMENT-DATE       PIC 9(8).
           05  INCT-SETTLEMENT-DATE-R REDEFINES INCT-SETTLEMENT-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-VESSEL-NAME           PIC X(40).
           05  INCT-SURVEYOR-REF          PIC X(12).
           05  INCT-PORT-OF-LOADING       PIC X(5).
           05  INCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCT-PERIL-CODE            PIC X(4).
           05  INCT-STATUS-CODE           PIC X(3).
           05  INCT-FILLER          PIC X(29).
