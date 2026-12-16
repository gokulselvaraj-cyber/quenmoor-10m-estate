      * ==================================================================
      * COPYBOOK : PRER07XH - GULF1REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER07XH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(12).
           05  PRER-QUANTITY              PIC S9(9) COMP.
           05  PRER-BROKER-REF            PIC X(14).
           05  PRER-LINE-COUNT            PIC S9(9) COMP.
           05  PRER-CONTACT-EMAIL         PIC X(80).
           05  PRER-PRIORITY              PIC S9(9) COMP.
           05  PRER-STATUS-CODE           PIC X(3).
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-REMARKS               PIC X(120).
           05  PRER-FILLER          PIC X(21).
