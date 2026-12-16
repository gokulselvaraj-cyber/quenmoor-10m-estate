      * ==================================================================
      * COPYBOOK : ACCB01NM - APAC BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB01NM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(10).
           05  ACCB-INSURED-NAME          PIC X(60).
           05  ACCB-CANCELLED-FLAG        PIC X.
           05  ACCB-STATUS-CODE           PIC X(3).
           05  ACCB-CONTACT-EMAIL         PIC X(80).
           05  ACCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-FILLER          PIC X(26).
