      * ==================================================================
      * COPYBOOK : INSB01YF - AMER BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB01YF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(10).
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-CONTACT-EMAIL         PIC X(80).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-REMARKS               PIC X(120).
           05  INSB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSB-FILLER          PIC X(31).
