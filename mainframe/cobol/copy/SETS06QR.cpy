      * ==================================================================
      * COPYBOOK : SETS06QR - NORDIC1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS06QR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-CONTACT-EMAIL         PIC X(80).
           05  SETS-INSURED-NAME          PIC X(60).
           05  SETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETS-SURVEYOR-REF          PIC X(12).
           05  SETS-PORT-OF-LOADING       PIC X(5).
           05  SETS-APPROVED-FLAG         PIC X.
           05  SETS-REMARKS               PIC X(120).
           05  SETS-CREATED-TS            PIC X(26).
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-SETTLEMENT-DATE       PIC 9(8).
           05  SETS-SETTLEMENT-DATE-R REDEFINES SETS-SETTLEMENT-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-FILLER          PIC X(19).
