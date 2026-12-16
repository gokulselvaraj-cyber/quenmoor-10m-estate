      * ==================================================================
      * COPYBOOK : CONT03RY - GULF TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT03RY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-QUANTITY              PIC S9(9) COMP.
           05  CONT-CONTACT-EMAIL         PIC X(80).
           05  CONT-PORT-OF-DISCHARGE     PIC X(5).
           05  CONT-PORT-OF-LOADING       PIC X(5).
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-UPDATED-TS            PIC X(26).
           05  CONT-TREATY-REF            PIC X(12).
           05  CONT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(38).
