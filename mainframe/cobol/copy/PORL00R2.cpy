      * ==================================================================
      * COPYBOOK : PORL00R2 - EMEA LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL00R2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(10).
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-CONTACT-EMAIL         PIC X(80).
           05  PORL-PERIL-CODE            PIC X(4).
           05  PORL-CANCELLED-FLAG        PIC X.
           05  PORL-CREATED-BY            PIC X(12).
           05  PORL-PRIORITY              PIC S9(9) COMP.
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-STATUS-CODE           PIC X(3).
           05  PORL-FILLER          PIC X(30).
