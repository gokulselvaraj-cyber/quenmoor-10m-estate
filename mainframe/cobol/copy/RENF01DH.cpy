      * ==================================================================
      * COPYBOOK : RENF01DH - APAC FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF01DH.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(10).
           05  RENF-APPROVED-FLAG         PIC X.
           05  RENF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-VOYAGE-REF            PIC X(16).
           05  RENF-PRIORITY              PIC S9(9) COMP.
           05  RENF-PORT-OF-DISCHARGE     PIC X(5).
           05  RENF-STATUS-CODE           PIC X(3).
           05  RENF-QUANTITY              PIC S9(9) COMP.
           05  RENF-FILLER          PIC X(21).
