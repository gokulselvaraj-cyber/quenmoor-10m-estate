      * ==================================================================
      * COPYBOOK : VESS06TD - NORDIC1STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS06TD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(10).
           05  VESS-LIEN-FLAG             PIC X.
           05  VESS-VOYAGE-REF            PIC X(16).
           05  VESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESS-REMARKS               PIC X(120).
           05  VESS-CREATED-BY            PIC X(12).
           05  VESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESS-FILLER          PIC X(17).
