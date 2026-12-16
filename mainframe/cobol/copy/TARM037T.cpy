      * ==================================================================
      * COPYBOOK : TARM037T - IBERIA MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM037T.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(10).
           05  TARM-CONTACT-EMAIL         PIC X(80).
           05  TARM-STATUS-CODE           PIC X(3).
           05  TARM-APPROVED-FLAG         PIC X.
           05  TARM-VESSEL-NAME           PIC X(40).
           05  TARM-VOYAGE-REF            PIC X(16).
           05  TARM-PORT-OF-LOADING       PIC X(5).
           05  TARM-PRIORITY              PIC S9(9) COMP.
           05  TARM-FILLER          PIC X(33).
