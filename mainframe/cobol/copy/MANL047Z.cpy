      * ==================================================================
      * COPYBOOK : MANL047Z - BALTIC LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL047Z.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(12).
           05  MANL-CREATED-TS            PIC X(26).
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-SURVEYOR-REF          PIC X(12).
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-INSURED-NAME          PIC X(60).
           05  MANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-CREATED-BY            PIC X(12).
           05  MANL-QUANTITY              PIC S9(9) COMP.
           05  MANL-FILLER          PIC X(39).
