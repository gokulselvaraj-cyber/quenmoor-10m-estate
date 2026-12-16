<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-carrier-summary: storage carrier for the nightly close --%>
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
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageCarrier.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCarrier.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCarrier.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-carrier.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageCarrier.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCarrier.storageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCarrier.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCarrier.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCarrier.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCarrier.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(storageCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${storageCarrier.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageCarrier.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-carrier.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageCarrier.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
