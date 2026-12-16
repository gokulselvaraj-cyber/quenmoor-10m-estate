<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-currency-search: inland currency for the claims handler queue --%>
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
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(inlandCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(inlandCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:if test="${inlandCurrency.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.currencyNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.currencyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.currencyNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandCurrency.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCurrency.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(inlandCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandCurrency.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${inlandCurrency.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandCurrency.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${inlandCurrency.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCurrency.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandCurrency.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCurrency.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
