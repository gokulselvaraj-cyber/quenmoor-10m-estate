      * ==================================================================
      * COPYBOOK : BINO0714 - NORDIC1OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO0714.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(12).
           05  BINO-BROKER-REF            PIC X(14).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-CONTACT-EMAIL         PIC X(80).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-LIEN-FLAG             PIC X.
           05  BINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINO-REMARKS               PIC X(120).
           05  BINO-FILLER          PIC X(32).
