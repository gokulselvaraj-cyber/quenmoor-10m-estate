      * ==================================================================
      * COPYBOOK : CARF04K8 - LEVANT FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF04K8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(16).
           05  CARF-SURVEYOR-REF          PIC X(12).
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-LINE-COUNT            PIC S9(9) COMP.
           05  CARF-CREATED-BY            PIC X(12).
           05  CARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARF-PRIORITY              PIC S9(9) COMP.
           05  CARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARF-EFFECTIVE-DATE        PIC 9(8).
           05  CARF-EFFECTIVE-DATE-R REDEFINES CARF-EFFECTIVE-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-CREATED-TS            PIC X(26).
           05  CARF-FILLER          PIC X(24).
