      * ==================================================================
      * COPYBOOK : INCT00V1 - EMEA TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT00V1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(16).
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-CREATED-TS            PIC X(26).
           05  INCT-BROKER-REF            PIC X(14).
           05  INCT-LIEN-FLAG             PIC X.
           05  INCT-PERIL-CODE            PIC X(4).
           05  INCT-COUNTRY-CODE          PIC X(2).
           05  INCT-FILLER          PIC X(29).
