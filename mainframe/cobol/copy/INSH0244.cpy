      * ==================================================================
      * COPYBOOK : INSH0244 - AMER HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0244.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(16).
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-REMARKS               PIC X(120).
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-FILLER          PIC X(20).
