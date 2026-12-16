<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-excess-detail: inland excess before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Excess" />
</jsp:include>
<div class="qnm-page qnm-inland-excess">
  <h1>Inland Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Remarks</th>
      <th>Broker ref</th>
      <th>Expiry date</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandExcess.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandExcess.excessNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.excessNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-excess.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandExcess.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandExcess.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandExcess.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${inlandExcess.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-excess.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-excess.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandExcess.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandExcess.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExcess.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExcess.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandExcess.netAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(inlandExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandExcess.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandExcess.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandExcess.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExcess.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-excess.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExcess.inlandRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandExcess.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandExcess.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandExcess.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${inlandExcess.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExcess.excessNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandExcess.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandExcess.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandExcess.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-excess.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandExcess.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
