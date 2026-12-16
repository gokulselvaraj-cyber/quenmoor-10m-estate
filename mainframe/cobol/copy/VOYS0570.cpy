      * ==================================================================
      * COPYBOOK : VOYS0570 - EMEA1STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS0570.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(12).
           05  VOYS-CARGO-CLASS           PIC X(4).
           05  VOYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYS-PORT-OF-LOADING       PIC X(5).
           05  VOYS-PERIL-CODE            PIC X(4).
           05  VOYS-CANCELLED-FLAG        PIC X.
           05  VOYS-LIEN-FLAG             PIC X.
           05  VOYS-TREATY-REF            PIC X(12).
           05  VOYS-LINE-COUNT            PIC S9(9) COMP.
           05  VOYS-FILLER          PIC X(28).
