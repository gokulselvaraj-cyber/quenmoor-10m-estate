      * ==================================================================
      * COPYBOOK : POLO00IC - OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO00IC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(16).
           05  POLO-REMARKS               PIC X(120).
           05  POLO-SURVEYOR-REF          PIC X(12).
           05  POLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLO-PERIL-CODE            PIC X(4).
           05  POLO-APPROVED-FLAG         PIC X.
           05  POLO-LINE-COUNT            PIC S9(9) COMP.
           05  POLO-STATUS-CODE           PIC X(3).
           05  POLO-FILLER          PIC X(28).
