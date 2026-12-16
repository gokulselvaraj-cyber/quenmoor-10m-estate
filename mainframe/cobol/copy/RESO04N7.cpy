      * ==================================================================
      * COPYBOOK : RESO04N7 - LEVANT OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO04N7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(16).
           05  RESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESO-STATUS-CODE           PIC X(3).
           05  RESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-PORT-OF-LOADING       PIC X(5).
           05  RESO-COUNTRY-CODE          PIC X(2).
           05  RESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-VOYAGE-REF            PIC X(16).
           05  RESO-FILLER          PIC X(35).
