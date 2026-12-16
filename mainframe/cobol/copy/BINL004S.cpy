      * ==================================================================
      * COPYBOOK : BINL004S - LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL004S.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINL-VOYAGE-REF            PIC X(16).
           05  BINL-CARGO-CLASS           PIC X(4).
           05  BINL-PRIORITY              PIC S9(9) COMP.
           05  BINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINL-INSURED-NAME          PIC X(60).
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-APPROVED-FLAG         PIC X.
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-VESSEL-NAME           PIC X(40).
           05  BINL-TREATY-REF            PIC X(12).
           05  BINL-SURVEYOR-REF          PIC X(12).
           05  BINL-FILLER          PIC X(20).
