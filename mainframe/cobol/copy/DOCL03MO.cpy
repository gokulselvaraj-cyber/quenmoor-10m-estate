      * ==================================================================
      * COPYBOOK : DOCL03MO - GULF LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL03MO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(16).
           05  DOCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-TREATY-REF            PIC X(12).
           05  DOCL-CREATED-TS            PIC X(26).
           05  DOCL-APPROVED-FLAG         PIC X.
           05  DOCL-INSURED-NAME          PIC X(60).
           05  DOCL-VESSEL-NAME           PIC X(40).
           05  DOCL-STATUS-CODE           PIC X(3).
           05  DOCL-LIEN-FLAG             PIC X.
           05  DOCL-REMARKS               PIC X(120).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-FILLER          PIC X(16).
