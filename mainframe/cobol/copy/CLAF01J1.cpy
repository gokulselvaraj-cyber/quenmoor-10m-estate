      * ==================================================================
      * COPYBOOK : CLAF01J1 - APAC FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF01J1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-VOYAGE-REF            PIC X(16).
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-CREATED-BY            PIC X(12).
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-LINE-COUNT            PIC S9(9) COMP.
           05  CLAF-VESSEL-NAME           PIC X(40).
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-CANCELLED-FLAG        PIC X.
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-FILLER          PIC X(29).
