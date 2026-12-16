      * ==================================================================
      * COPYBOOK : RETP04CK - BALTIC PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP04CK.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(16).
           05  RETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETP-BROKER-REF            PIC X(14).
           05  RETP-LIEN-FLAG             PIC X.
           05  RETP-APPROVED-FLAG         PIC X.
           05  RETP-PERIL-CODE            PIC X(4).
           05  RETP-CREATED-TS            PIC X(26).
           05  RETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETP-FILLER          PIC X(36).
