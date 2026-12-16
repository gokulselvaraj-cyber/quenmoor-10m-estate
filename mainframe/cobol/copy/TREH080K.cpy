      * ==================================================================
      * COPYBOOK : TREH080K - GULF1HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH080K.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(12).
           05  TREH-BROKER-REF            PIC X(14).
           05  TREH-CREATED-TS            PIC X(26).
           05  TREH-PERIL-CODE            PIC X(4).
           05  TREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREH-VESSEL-NAME           PIC X(40).
           05  TREH-STATUS-CODE           PIC X(3).
           05  TREH-UPDATED-TS            PIC X(26).
           05  TREH-PRIORITY              PIC S9(9) COMP.
           05  TREH-REMARKS               PIC X(120).
           05  TREH-VOYAGE-REF            PIC X(16).
           05  TREH-QUANTITY              PIC S9(9) COMP.
           05  TREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREH-FILLER          PIC X(36).
