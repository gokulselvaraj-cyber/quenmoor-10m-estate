      * ==================================================================
      * COPYBOOK : CESF07EJ - IBERIA1FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF07EJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(12).
           05  CESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-PORT-OF-DISCHARGE     PIC X(5).
           05  CESF-TREATY-REF            PIC X(12).
           05  CESF-EFFECTIVE-DATE        PIC 9(8).
           05  CESF-EFFECTIVE-DATE-R REDEFINES CESF-EFFECTIVE-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-LIEN-FLAG             PIC X.
           05  CESF-STATUS-CODE           PIC X(3).
           05  CESF-VESSEL-NAME           PIC X(40).
           05  CESF-BROKER-REF            PIC X(14).
           05  CESF-CREATED-BY            PIC X(12).
           05  CESF-FILLER          PIC X(35).
