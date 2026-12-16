      * ==================================================================
      * COPYBOOK : POLS00QO - EMEA STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS00QO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-TREATY-REF            PIC X(12).
           05  POLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLS-PORT-OF-DISCHARGE     PIC X(5).
           05  POLS-STATUS-CODE           PIC X(3).
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-PERIL-CODE            PIC X(4).
           05  POLS-VOYAGE-REF            PIC X(16).
           05  POLS-EXPIRY-DATE           PIC 9(8).
           05  POLS-EXPIRY-DATE-R REDEFINES POLS-EXPIRY-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-INSURED-NAME          PIC X(60).
           05  POLS-FILLER          PIC X(16).
