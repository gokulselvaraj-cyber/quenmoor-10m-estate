      * ==================================================================
      * COPYBOOK : CLAS0691 - AMER1STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS0691.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-UPDATED-TS            PIC X(26).
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-CREATED-BY            PIC X(12).
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-LIEN-FLAG             PIC X.
           05  CLAS-QUANTITY              PIC S9(9) COMP.
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-SURVEYOR-REF          PIC X(12).
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-FILLER          PIC X(29).
