<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-clause-edit: liability clause ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Clause" />
</jsp:include>
<div class="qnm-page qnm-liability-clause">
  <h1>Liability Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Liability ref</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
      <th>Reserve amount</th>
      <th>Currency code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityClause.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClause.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityClause.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClause.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityClause.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityClause.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityClause.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClause.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityClause.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClause.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClause.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityClause.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClause.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClause.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-clause.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityClause.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityClause.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityClause.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${liabilityClause.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityClause.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${liabilityClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClause.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityClause.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${liabilityClause.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityClause.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityClause.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-clause.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClause.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClause.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
