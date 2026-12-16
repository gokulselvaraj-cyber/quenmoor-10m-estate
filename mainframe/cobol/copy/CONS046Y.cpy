      * ==================================================================
      * COPYBOOK : CONS046Y - BALTIC STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS046Y.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-COUNTRY-CODE          PIC X(2).
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-CURRENCY-CODE         PIC X(3).
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-PORT-OF-LOADING       PIC X(5).
           05  CONS-FILLER          PIC X(26).
