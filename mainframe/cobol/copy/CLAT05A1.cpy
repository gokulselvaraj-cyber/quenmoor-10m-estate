      * ==================================================================
      * COPYBOOK : CLAT05A1 - EMEA1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT05A1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-CREATED-TS            PIC X(26).
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-UPDATED-TS            PIC X(26).
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-TREATY-REF            PIC X(12).
           05  CLAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-VOYAGE-REF            PIC X(16).
           05  CLAT-FILLER          PIC X(17).
