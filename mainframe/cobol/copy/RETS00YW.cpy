      * ==================================================================
      * COPYBOOK : RETS00YW - EMEA STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS00YW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(10).
           05  RETS-STATUS-CODE           PIC X(3).
           05  RETS-SETTLEMENT-DATE       PIC 9(8).
           05  RETS-SETTLEMENT-DATE-R REDEFINES RETS-SETTLEMENT-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-REMARKS               PIC X(120).
           05  RETS-SURVEYOR-REF          PIC X(12).
           05  RETS-APPROVED-FLAG         PIC X.
           05  RETS-CONTACT-EMAIL         PIC X(80).
           05  RETS-VOYAGE-REF            PIC X(16).
           05  RETS-CREATED-BY            PIC X(12).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-CARGO-CLASS           PIC X(4).
           05  RETS-FILLER          PIC X(24).
