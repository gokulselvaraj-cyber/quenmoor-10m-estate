      * ==================================================================
      * COPYBOOK : EXCB04UP - LEVANT BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB04UP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(12).
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-REMARKS               PIC X(120).
           05  EXCB-APPROVED-FLAG         PIC X.
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-FILLER          PIC X(17).
