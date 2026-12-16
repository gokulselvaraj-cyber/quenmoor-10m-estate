      * ==================================================================
      * COPYBOOK : CARP06JW - AMER1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP06JW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(12).
           05  CARP-BROKER-REF            PIC X(14).
           05  CARP-STATUS-CODE           PIC X(3).
           05  CARP-VOYAGE-REF            PIC X(16).
           05  CARP-PORT-OF-DISCHARGE     PIC X(5).
           05  CARP-LIEN-FLAG             PIC X.
           05  CARP-REMARKS               PIC X(120).
           05  CARP-VESSEL-NAME           PIC X(40).
           05  CARP-CREATED-BY            PIC X(12).
           05  CARP-TREATY-REF            PIC X(12).
           05  CARP-PORT-OF-LOADING       PIC X(5).
           05  CARP-APPROVED-FLAG         PIC X.
           05  CARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARP-FILLER          PIC X(36).
