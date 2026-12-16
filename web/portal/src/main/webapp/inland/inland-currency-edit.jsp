<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-currency-edit: inland currency for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Currency" />
</jsp:include>
<div class="qnm-page qnm-inland-currency">
  <h1>Inland Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Inland ref</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Rate pct</th>
      <th>Contact email</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandCurrency.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandCurrency.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandCurrency.currencyNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.currencyNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCurrency.currencyNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCurrency.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${inlandCurrency.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandCurrency.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCurrency.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandCurrency.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${inlandCurrency.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
