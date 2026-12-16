      * ==================================================================
      * COPYBOOK : VOYS03J0 - GULF STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS03J0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(12).
           05  VOYS-CARGO-CLASS           PIC X(4).
           05  VOYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYS-QUANTITY              PIC S9(9) COMP.
           05  VOYS-TREATY-REF            PIC X(12).
           05  VOYS-CANCELLED-FLAG        PIC X.
           05  VOYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYS-REMARKS               PIC X(120).
           05  VOYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYS-FILLER          PIC X(28).
