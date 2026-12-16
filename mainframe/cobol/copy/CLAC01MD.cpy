      * ==================================================================
      * COPYBOOK : CLAC01MD - APAC CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC01MD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-FILLER          PIC X(29).
