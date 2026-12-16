      * ==================================================================
      * COPYBOOK : EXCF00D3 - FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF00D3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-BROKER-REF            PIC X(14).
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(31).
