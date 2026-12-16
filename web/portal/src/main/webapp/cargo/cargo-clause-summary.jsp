<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-clause-summary: cargo clause for the nightly close --%>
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
    <c:when test="${cargoClause.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoClause.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${cargoClause.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.clauseNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.clauseNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-clause.clause-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
