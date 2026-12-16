      * ==================================================================
      * COPYBOOK : RATI04Z4 - LEVANT INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI04Z4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(12).
           05  RATI-REMARKS               PIC X(120).
           05  RATI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATI-LIEN-FLAG             PIC X.
           05  RATI-CONTACT-EMAIL         PIC X(80).
           05  RATI-PERIL-CODE            PIC X(4).
           05  RATI-APPROVED-FLAG         PIC X.
           05  RATI-PORT-OF-DISCHARGE     PIC X(5).
           05  RATI-FILLER          PIC X(32).
