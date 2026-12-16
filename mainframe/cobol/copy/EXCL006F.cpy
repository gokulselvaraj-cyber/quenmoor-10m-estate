      * ==================================================================
      * COPYBOOK : EXCL006F - LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL006F.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-CREATED-TS            PIC X(26).
           05  EXCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-LIEN-FLAG             PIC X.
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-INSURED-NAME          PIC X(60).
           05  EXCL-UPDATED-TS            PIC X(26).
           05  EXCL-FILLER          PIC X(31).
