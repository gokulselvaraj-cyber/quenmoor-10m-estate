<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-premium-edit: storage premium for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Premium" />
</jsp:include>
<div class="qnm-page qnm-storage-premium">
  <h1>Storage Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Storage ref</th>
      <th>Remarks</th>
      <th>Quantity</th>
      <th>Gross weight kg</th>
      <th>Container count</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storagePremium.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${storagePremium.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storagePremium.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-premium.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storagePremium.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${storagePremium.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storagePremium.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePremium.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePremium.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePremium.storageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePremium.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(storagePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storagePremium.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${storagePremium.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePremium.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
