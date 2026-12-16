      * ==================================================================
      * COPYBOOK : HOLS04PB - LEVANT STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS04PB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(12).
           05  HOLS-TREATY-REF            PIC X(12).
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLS-LIEN-FLAG             PIC X.
           05  HOLS-PERIL-CODE            PIC X(4).
           05  HOLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLS-VOYAGE-REF            PIC X(16).
           05  HOLS-CONTACT-EMAIL         PIC X(80).
           05  HOLS-UPDATED-TS            PIC X(26).
           05  HOLS-FILLER          PIC X(39).
