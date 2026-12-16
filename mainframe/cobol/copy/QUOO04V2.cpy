      * ==================================================================
      * COPYBOOK : QUOO04V2 - LEVANT OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO04V2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(16).
           05  QUOO-CONTACT-EMAIL         PIC X(80).
           05  QUOO-LIEN-FLAG             PIC X.
           05  QUOO-STATUS-CODE           PIC X(3).
           05  QUOO-COUNTRY-CODE          PIC X(2).
           05  QUOO-VESSEL-NAME           PIC X(40).
           05  QUOO-REMARKS               PIC X(120).
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-LINE-COUNT            PIC S9(9) COMP.
           05  QUOO-CANCELLED-FLAG        PIC X.
           05  QUOO-CREATED-BY            PIC X(12).
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-FILLER          PIC X(30).
