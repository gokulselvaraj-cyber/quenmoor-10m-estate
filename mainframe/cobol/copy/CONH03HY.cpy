      * ==================================================================
      * COPYBOOK : CONH03HY - GULF HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH03HY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-COUNTRY-CODE          PIC X(2).
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-REMARKS               PIC X(120).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-FILLER          PIC X(38).
