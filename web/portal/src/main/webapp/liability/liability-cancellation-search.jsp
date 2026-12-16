<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-cancellation-search: liability cancellation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Cancellation" />
</jsp:include>
<div class="qnm-page qnm-liability-cancellation">
  <h1>Liability Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Liability ref</th>
      <th>Deductible amount</th>
      <th>Settlement date</th>
      <th>Gross amount</th>
      <th>Quantity</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityCancellation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityCancellation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityCancellation.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCancellation.liabilityRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCancellation.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCancellation.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCancellation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityCancellation.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityCancellation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityCancellation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityCancellation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityCancellation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${liabilityCancellation.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityCancellation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityCancellation.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCancellation.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCancellation.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCancellation.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCancellation.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cancellation.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCancellation.cancellationNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(liabilityCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${liabilityCancellation.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCancellation.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityCancellation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${liabilityCancellation.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cancellation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCancellation.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCancellation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCancellation.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cancellation.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityCancellation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityCancellation.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cancellation.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
