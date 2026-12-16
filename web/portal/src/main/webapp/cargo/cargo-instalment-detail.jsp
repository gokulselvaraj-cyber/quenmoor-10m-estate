<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-instalment-detail: cargo instalment when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Instalment" />
</jsp:include>
<div class="qnm-page qnm-cargo-instalment">
  <h1>Cargo Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Cargo ref</th>
      <th>Cargo class</th>
      <th>Cancelled flag</th>
      <th>Settlement date</th>
      <th>Expiry date</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoInstalment.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInstalment.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInstalment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.instalmentNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInstalment.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInstalment.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInstalment.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInstalment.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoInstalment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${cargoInstalment.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInstalment.approvedFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-instalment.cargo-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
