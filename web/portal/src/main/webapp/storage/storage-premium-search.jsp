<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-premium-search: storage premium for the quarter-end accrual --%>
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
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(storagePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:if test="${storagePremium.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storagePremium.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storagePremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storagePremium.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storagePremium.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-premium.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePremium.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePremium.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePremium.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-premium.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(storagePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
