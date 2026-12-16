      * ==================================================================
      * COPYBOOK : STAH07G9 - IBERIA1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH07G9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-PORT-OF-LOADING       PIC X(5).
           05  STAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAH-VOYAGE-REF            PIC X(16).
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAH-CANCELLED-FLAG        PIC X.
           05  STAH-CREATED-BY            PIC X(12).
           05  STAH-REMARKS               PIC X(120).
           05  STAH-STATUS-CODE           PIC X(3).
           05  STAH-TREATY-REF            PIC X(12).
           05  STAH-FILLER          PIC X(25).
