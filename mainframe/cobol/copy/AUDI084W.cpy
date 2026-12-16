      * ==================================================================
      * COPYBOOK : AUDI084W - GULF1INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI084W.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(12).
           05  AUDI-APPROVED-FLAG         PIC X.
           05  AUDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDI-LIEN-FLAG             PIC X.
           05  AUDI-COUNTRY-CODE          PIC X(2).
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-TREATY-REF            PIC X(12).
           05  AUDI-CREATED-TS            PIC X(26).
           05  AUDI-FILLER          PIC X(24).
