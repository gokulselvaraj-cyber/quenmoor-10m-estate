      * ==================================================================
      * COPYBOOK : PORT06WQ - NORDIC1TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT06WQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(12).
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-REMARKS               PIC X(120).
           05  PORT-PRIORITY              PIC S9(9) COMP.
           05  PORT-LINE-COUNT            PIC S9(9) COMP.
           05  PORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORT-VOYAGE-REF            PIC X(16).
           05  PORT-APPROVED-FLAG         PIC X.
           05  PORT-FILLER          PIC X(18).
