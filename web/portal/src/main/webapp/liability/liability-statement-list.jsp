<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-statement-list: liability statement for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Statement" />
</jsp:include>
<div class="qnm-page qnm-liability-statement">
  <h1>Liability Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Liability ref</th>
      <th>Effective date</th>
      <th>Rate pct</th>
      <th>Sum insured</th>
      <th>Gross amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityStatement.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-statement.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityStatement.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-statement.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityStatement.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-statement.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityStatement.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityStatement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityStatement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityStatement.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityStatement.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityStatement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityStatement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityStatement.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-statement.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityStatement.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-statement.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityStatement.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(liabilityStatement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityStatement.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityStatement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityStatement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityStatement.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityStatement.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-statement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityStatement.createdTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityStatement.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityStatement.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityStatement.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityStatement.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-statement.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityStatement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityStatement.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityStatement.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${liabilityStatement.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-statement.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityStatement.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-statement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityStatement.statementNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-statement.statement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityStatement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityStatement.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityStatement.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
