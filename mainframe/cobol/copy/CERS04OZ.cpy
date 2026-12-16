      * ==================================================================
      * COPYBOOK : CERS04OZ - LEVANT STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS04OZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(10).
           05  CERS-CREATED-BY            PIC X(12).
           05  CERS-EXPIRY-DATE           PIC 9(8).
           05  CERS-EXPIRY-DATE-R REDEFINES CERS-EXPIRY-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-SETTLEMENT-DATE       PIC 9(8).
           05  CERS-SETTLEMENT-DATE-R REDEFINES CERS-SETTLEMENT-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-BROKER-REF            PIC X(14).
           05  CERS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERS-APPROVED-FLAG         PIC X.
           05  CERS-INSURED-NAME          PIC X(60).
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-TREATY-REF            PIC X(12).
           05  CERS-STATUS-CODE           PIC X(3).
           05  CERS-FILLER          PIC X(27).
