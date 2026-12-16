      * ==================================================================
      * COPYBOOK : CONT073Y - NORDIC1TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT073Y.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONT-REMARKS               PIC X(120).
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-PRIORITY              PIC S9(9) COMP.
           05  CONT-BROKER-REF            PIC X(14).
           05  CONT-QUANTITY              PIC S9(9) COMP.
           05  CONT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-LINE-COUNT            PIC S9(9) COMP.
           05  CONT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONT-CONTACT-EMAIL         PIC X(80).
           05  CONT-PERIL-CODE            PIC X(4).
           05  CONT-FILLER          PIC X(38).
