      * ==================================================================
      * COPYBOOK : DOCI041O - BALTIC INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI041O.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(12).
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-LINE-COUNT            PIC S9(9) COMP.
           05  DOCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCI-CANCELLED-FLAG        PIC X.
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-APPROVED-FLAG         PIC X.
           05  DOCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-FILLER          PIC X(28).
