      * ==================================================================
      * COPYBOOK : PORP03HE - GULF PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP03HE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(16).
           05  PORP-PORT-OF-LOADING       PIC X(5).
           05  PORP-COUNTRY-CODE          PIC X(2).
           05  PORP-CREATED-BY            PIC X(12).
           05  PORP-VESSEL-NAME           PIC X(40).
           05  PORP-STATUS-CODE           PIC X(3).
           05  PORP-CARGO-CLASS           PIC X(4).
           05  PORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORP-LIEN-FLAG             PIC X.
           05  PORP-PRIORITY              PIC S9(9) COMP.
           05  PORP-FILLER          PIC X(18).
