      * ==================================================================
      * COPYBOOK : RETL01M8 - APAC LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL01M8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(10).
           05  RETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETL-CONTACT-EMAIL         PIC X(80).
           05  RETL-PRIORITY              PIC S9(9) COMP.
           05  RETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-CREATED-TS            PIC X(26).
           05  RETL-VESSEL-NAME           PIC X(40).
           05  RETL-FILLER          PIC X(24).
