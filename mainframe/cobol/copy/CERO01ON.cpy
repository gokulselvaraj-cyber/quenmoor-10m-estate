      * ==================================================================
      * COPYBOOK : CERO01ON - AMER OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO01ON.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(10).
           05  CERO-CURRENCY-CODE         PIC X(3).
           05  CERO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERO-TREATY-REF            PIC X(12).
           05  CERO-CANCELLED-FLAG        PIC X.
           05  CERO-SURVEYOR-REF          PIC X(12).
           05  CERO-LINE-COUNT            PIC S9(9) COMP.
           05  CERO-VESSEL-NAME           PIC X(40).
           05  CERO-CREATED-TS            PIC X(26).
           05  CERO-VOYAGE-REF            PIC X(16).
           05  CERO-COUNTRY-CODE          PIC X(2).
           05  CERO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERO-APPROVED-FLAG         PIC X.
           05  CERO-FILLER          PIC X(39).
