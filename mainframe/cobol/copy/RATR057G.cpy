      * ==================================================================
      * COPYBOOK : RATR057G - EMEA1REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR057G.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-VESSEL-NAME           PIC X(40).
           05  RATR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATR-PORT-OF-LOADING       PIC X(5).
           05  RATR-LINE-COUNT            PIC S9(9) COMP.
           05  RATR-PERIL-CODE            PIC X(4).
           05  RATR-CONTACT-EMAIL         PIC X(80).
           05  RATR-VOYAGE-REF            PIC X(16).
           05  RATR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATR-BROKER-REF            PIC X(14).
           05  RATR-PORT-OF-DISCHARGE     PIC X(5).
           05  RATR-FILLER          PIC X(20).
