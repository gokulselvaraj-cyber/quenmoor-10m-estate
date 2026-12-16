      * ==================================================================
      * COPYBOOK : VESC04EP - BALTIC CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC04EP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-PERIL-CODE            PIC X(4).
           05  VESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESC-STATUS-CODE           PIC X(3).
           05  VESC-LINE-COUNT            PIC S9(9) COMP.
           05  VESC-CREATED-BY            PIC X(12).
           05  VESC-VOYAGE-REF            PIC X(16).
           05  VESC-TREATY-REF            PIC X(12).
           05  VESC-CARGO-CLASS           PIC X(4).
           05  VESC-FILLER          PIC X(17).
