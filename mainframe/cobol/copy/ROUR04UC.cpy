      * ==================================================================
      * COPYBOOK : ROUR04UC - LEVANT REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR04UC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(16).
           05  ROUR-STATUS-CODE           PIC X(3).
           05  ROUR-LIEN-FLAG             PIC X.
           05  ROUR-SURVEYOR-REF          PIC X(12).
           05  ROUR-CREATED-BY            PIC X(12).
           05  ROUR-VOYAGE-REF            PIC X(16).
           05  ROUR-TREATY-REF            PIC X(12).
           05  ROUR-CONTACT-EMAIL         PIC X(80).
           05  ROUR-PRIORITY              PIC S9(9) COMP.
           05  ROUR-UPDATED-TS            PIC X(26).
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-FILLER          PIC X(28).
