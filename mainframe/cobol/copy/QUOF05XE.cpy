      * ==================================================================
      * COPYBOOK : QUOF05XE - APAC1FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF05XE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(12).
           05  QUOF-SETTLEMENT-DATE       PIC 9(8).
           05  QUOF-SETTLEMENT-DATE-R REDEFINES QUOF-SETTLEMENT-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-APPROVED-FLAG         PIC X.
           05  QUOF-TREATY-REF            PIC X(12).
           05  QUOF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOF-STATUS-CODE           PIC X(3).
           05  QUOF-CANCELLED-FLAG        PIC X.
           05  QUOF-SURVEYOR-REF          PIC X(12).
           05  QUOF-UPDATED-TS            PIC X(26).
           05  QUOF-BROKER-REF            PIC X(14).
           05  QUOF-FILLER          PIC X(18).
