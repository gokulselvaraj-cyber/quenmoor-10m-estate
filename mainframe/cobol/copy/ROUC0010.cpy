      * ==================================================================
      * COPYBOOK : ROUC0010 - CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC0010.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(16).
           05  ROUC-SURVEYOR-REF          PIC X(12).
           05  ROUC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUC-LIEN-FLAG             PIC X.
           05  ROUC-INSURED-NAME          PIC X(60).
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-CARGO-CLASS           PIC X(4).
           05  ROUC-VOYAGE-REF            PIC X(16).
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-TREATY-REF            PIC X(12).
           05  ROUC-APPROVED-FLAG         PIC X.
           05  ROUC-PRIORITY              PIC S9(9) COMP.
           05  ROUC-CREATED-TS            PIC X(26).
           05  ROUC-FILLER          PIC X(28).
