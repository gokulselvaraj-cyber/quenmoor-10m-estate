<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-excess-detail: storage excess for sanction screening --%>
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
  <c:choose>
    <c:when test="${storageExcess.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageExcess.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storageExcess.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageExcess.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageExcess.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-excess.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageExcess.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${storageExcess.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExcess.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageExcess.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${storageExcess.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageExcess.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageExcess.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExcess.insuredName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExcess.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExcess.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
