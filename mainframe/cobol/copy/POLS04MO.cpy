      * ==================================================================
      * COPYBOOK : POLS04MO - LEVANT STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS04MO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-VOYAGE-REF            PIC X(16).
           05  POLS-INSURED-NAME          PIC X(60).
           05  POLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLS-SURVEYOR-REF          PIC X(12).
           05  POLS-PERIL-CODE            PIC X(4).
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-PRIORITY              PIC S9(9) COMP.
           05  POLS-CANCELLED-FLAG        PIC X.
           05  POLS-REMARKS               PIC X(120).
           05  POLS-CURRENCY-CODE         PIC X(3).
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-FILLER          PIC X(16).
