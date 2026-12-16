      * ==================================================================
      * COPYBOOK : RETB06R8 - NORDIC1BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB06R8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(16).
           05  RETB-CONTACT-EMAIL         PIC X(80).
           05  RETB-VESSEL-NAME           PIC X(40).
           05  RETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-PRIORITY              PIC S9(9) COMP.
           05  RETB-PERIL-CODE            PIC X(4).
           05  RETB-APPROVED-FLAG         PIC X.
           05  RETB-FILLER          PIC X(36).
