      * ==================================================================
      * COPYBOOK : RETS06IW - AMER1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS06IW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(12).
           05  RETS-LINE-COUNT            PIC S9(9) COMP.
           05  RETS-COUNTRY-CODE          PIC X(2).
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETS-APPROVED-FLAG         PIC X.
           05  RETS-STATUS-CODE           PIC X(3).
           05  RETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETS-REMARKS               PIC X(120).
           05  RETS-FILLER          PIC X(24).
