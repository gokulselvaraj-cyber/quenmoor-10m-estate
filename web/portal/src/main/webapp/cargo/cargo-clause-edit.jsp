<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-clause-edit: cargo clause when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Clause" />
</jsp:include>
<div class="qnm-page qnm-cargo-clause">
  <h1>Cargo Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Cargo ref</th>
      <th>Peril code</th>
      <th>Voyage ref</th>
      <th>Surveyor ref</th>
      <th>Status code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoClause.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoClause.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoClause.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoClause.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoClause.perilCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
