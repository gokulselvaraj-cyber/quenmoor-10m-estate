      * ==================================================================
      * COPYBOOK : RETS02MW - NORDIC STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS02MW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(16).
           05  RETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETS-PORT-OF-DISCHARGE     PIC X(5).
           05  RETS-COUNTRY-CODE          PIC X(2).
           05  RETS-CONTACT-EMAIL         PIC X(80).
           05  RETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETS-LINE-COUNT            PIC S9(9) COMP.
           05  RETS-VOYAGE-REF            PIC X(16).
           05  RETS-FILLER          PIC X(24).
