      * ==================================================================
      * COPYBOOK : BORT05GX - EMEA1TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT05GX.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(16).
           05  BORT-CONTACT-EMAIL         PIC X(80).
           05  BORT-CURRENCY-CODE         PIC X(3).
           05  BORT-REMARKS               PIC X(120).
           05  BORT-CREATED-TS            PIC X(26).
           05  BORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORT-LIEN-FLAG             PIC X.
           05  BORT-APPROVED-FLAG         PIC X.
           05  BORT-STATUS-CODE           PIC X(3).
           05  BORT-FILLER          PIC X(25).
