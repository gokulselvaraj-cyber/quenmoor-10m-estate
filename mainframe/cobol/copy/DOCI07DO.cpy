      * ==================================================================
      * COPYBOOK : DOCI07DO - IBERIA1INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI07DO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(12).
           05  DOCI-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-LIEN-FLAG             PIC X.
           05  DOCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-INSURED-NAME          PIC X(60).
           05  DOCI-PERIL-CODE            PIC X(4).
           05  DOCI-LINE-COUNT            PIC S9(9) COMP.
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-FILLER          PIC X(28).
