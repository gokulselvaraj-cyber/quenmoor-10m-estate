<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-depot-list: storage depot for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Depot" />
</jsp:include>
<div class="qnm-page qnm-storage-depot">
  <h1>Storage Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Storage ref</th>
      <th>Surveyor ref</th>
      <th>Approved flag</th>
      <th>Voyage ref</th>
      <th>Rate pct</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageDepot.expiryDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDepot.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-depot.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageDepot.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-depot.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageDepot.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-depot.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDepot.ratePct == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(storageDepot.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${storageDepot.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-depot.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageDepot.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-depot.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageDepot.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageDepot.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-depot.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(storageDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageDepot.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageDepot.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${storageDepot.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-depot.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageDepot.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-depot.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageDepot.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-depot.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDepot.depotNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageDepot.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageDepot.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageDepot.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDepot.depotNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageDepot.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageDepot.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageDepot.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDepot.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageDepot.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDepot.taxAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDepot.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDepot.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-depot.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
