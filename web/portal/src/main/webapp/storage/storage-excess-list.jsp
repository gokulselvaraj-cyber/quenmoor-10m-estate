<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-excess-list: storage excess for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Excess" />
</jsp:include>
<div class="qnm-page qnm-storage-excess">
  <h1>Storage Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Storage ref</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Port of discharge</th>
      <th>Insured name</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageExcess.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageExcess.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageExcess.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExcess.excessNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExcess.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageExcess.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${storageExcess.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-excess.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageExcess.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${storageExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageExcess.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageExcess.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${storageExcess.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExcess.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageExcess.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageExcess.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-excess.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(storageExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:if test="${storageExcess.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-excess.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
