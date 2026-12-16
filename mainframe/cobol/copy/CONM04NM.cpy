      * ==================================================================
      * COPYBOOK : CONM04NM - LEVANT MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM04NM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-SURVEYOR-REF          PIC X(12).
           05  CONM-UPDATED-TS            PIC X(26).
           05  CONM-CURRENCY-CODE         PIC X(3).
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONM-EXPIRY-DATE           PIC 9(8).
           05  CONM-EXPIRY-DATE-R REDEFINES CONM-EXPIRY-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-LINE-COUNT            PIC S9(9) COMP.
           05  CONM-TREATY-REF            PIC X(12).
           05  CONM-FILLER          PIC X(26).
