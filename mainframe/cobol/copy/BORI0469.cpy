      * ==================================================================
      * COPYBOOK : BORI0469 - BALTIC INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI0469.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-COUNTRY-CODE          PIC X(2).
           05  BORI-LIEN-FLAG             PIC X.
           05  BORI-PRIORITY              PIC S9(9) COMP.
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-PORT-OF-LOADING       PIC X(5).
           05  BORI-UPDATED-TS            PIC X(26).
           05  BORI-VESSEL-NAME           PIC X(40).
           05  BORI-QUANTITY              PIC S9(9) COMP.
           05  BORI-FILLER          PIC X(25).
