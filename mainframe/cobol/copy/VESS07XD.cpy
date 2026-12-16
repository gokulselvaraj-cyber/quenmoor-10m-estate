      * ==================================================================
      * COPYBOOK : VESS07XD - GULF1STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS07XD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(12).
           05  VESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESS-PERIL-CODE            PIC X(4).
           05  VESS-INSURED-NAME          PIC X(60).
           05  VESS-CREATED-BY            PIC X(12).
           05  VESS-QUANTITY              PIC S9(9) COMP.
           05  VESS-BROKER-REF            PIC X(14).
           05  VESS-FILLER          PIC X(17).
