      * ==================================================================
      * COPYBOOK : CARF0688 - AMER1FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF0688.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-PRIORITY              PIC S9(9) COMP.
           05  CARF-EXPIRY-DATE           PIC 9(8).
           05  CARF-EXPIRY-DATE-R REDEFINES CARF-EXPIRY-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-APPROVED-FLAG         PIC X.
           05  CARF-BROKER-REF            PIC X(14).
           05  CARF-TREATY-REF            PIC X(12).
           05  CARF-STATUS-CODE           PIC X(3).
           05  CARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-SETTLEMENT-DATE       PIC 9(8).
           05  CARF-SETTLEMENT-DATE-R REDEFINES CARF-SETTLEMENT-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-FILLER          PIC X(24).
