      * ==================================================================
      * COPYBOOK : RETP05GK - EMEA1PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP05GK.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(12).
           05  RETP-COUNTRY-CODE          PIC X(2).
           05  RETP-CURRENCY-CODE         PIC X(3).
           05  RETP-CARGO-CLASS           PIC X(4).
           05  RETP-BROKER-REF            PIC X(14).
           05  RETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETP-PRIORITY              PIC S9(9) COMP.
           05  RETP-PERIL-CODE            PIC X(4).
           05  RETP-QUANTITY              PIC S9(9) COMP.
           05  RETP-TREATY-REF            PIC X(12).
           05  RETP-FILLER          PIC X(36).
