      * ==================================================================
      * COPYBOOK : EXPM02HL - NORDIC MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM02HL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(10).
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-VOYAGE-REF            PIC X(16).
           05  EXPM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPM-VESSEL-NAME           PIC X(40).
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-FILLER          PIC X(25).
