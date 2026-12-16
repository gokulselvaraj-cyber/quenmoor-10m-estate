      * ==================================================================
      * COPYBOOK : CANI04C6 - BALTIC INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI04C6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(16).
           05  CANI-PERIL-CODE            PIC X(4).
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-PRIORITY              PIC S9(9) COMP.
           05  CANI-LIEN-FLAG             PIC X.
           05  CANI-REMARKS               PIC X(120).
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-CURRENCY-CODE         PIC X(3).
           05  CANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANI-FILLER          PIC X(22).
