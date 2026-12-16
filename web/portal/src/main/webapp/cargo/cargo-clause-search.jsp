<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-clause-search: cargo clause when the vessel changes flag --%>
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
  <c:if test="${cargoClause.clauseNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoClause.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${cargoClause.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-clause.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.cargoRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoClause.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoClause.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-clause.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoClause.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-clause.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoClause.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoClause.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoClause.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${cargoClause.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-clause.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.createdTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoClause.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoClause.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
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
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoClause.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoClause.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoClause.clauseNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoClause.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-clause.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoClause.approvedFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoClause.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoClause.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-clause.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
