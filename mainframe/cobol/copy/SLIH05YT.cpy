      * ==================================================================
      * COPYBOOK : SLIH05YT - APAC1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH05YT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(10).
           05  SLIH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIH-STATUS-CODE           PIC X(3).
           05  SLIH-INSURED-NAME          PIC X(60).
           05  SLIH-PORT-OF-LOADING       PIC X(5).
           05  SLIH-TREATY-REF            PIC X(12).
           05  SLIH-SURVEYOR-REF          PIC X(12).
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-CREATED-TS            PIC X(26).
           05  SLIH-PERIL-CODE            PIC X(4).
           05  SLIH-CURRENCY-CODE         PIC X(3).
           05  SLIH-FILLER          PIC X(21).
