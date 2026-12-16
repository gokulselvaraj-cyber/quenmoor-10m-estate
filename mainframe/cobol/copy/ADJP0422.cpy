      * ==================================================================
      * COPYBOOK : ADJP0422 - BALTIC PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP0422.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(16).
           05  ADJP-VESSEL-NAME           PIC X(40).
           05  ADJP-VOYAGE-REF            PIC X(16).
           05  ADJP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJP-CANCELLED-FLAG        PIC X.
           05  ADJP-STATUS-CODE           PIC X(3).
           05  ADJP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJP-CREATED-BY            PIC X(12).
           05  ADJP-LINE-COUNT            PIC S9(9) COMP.
           05  ADJP-CREATED-TS            PIC X(26).
           05  ADJP-FILLER          PIC X(18).
