<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-carrier-detail: storage carrier once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Carrier" />
</jsp:include>
<div class="qnm-page qnm-storage-carrier">
  <h1>Storage Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Storage ref</th>
      <th>Created ts</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Reserve amount</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageCarrier.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCarrier.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storageCarrier.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-carrier.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCarrier.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCarrier.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-carrier.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCarrier.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCarrier.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCarrier.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCarrier.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-carrier.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-carrier.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageCarrier.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storageCarrier.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-carrier.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageCarrier.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCarrier.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
