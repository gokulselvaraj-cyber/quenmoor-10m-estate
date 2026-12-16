<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-container-edit: storage container before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Container" />
</jsp:include>
<div class="qnm-page qnm-storage-container">
  <h1>Storage Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Storage ref</th>
      <th>Expiry date</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Vessel name</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageContainer.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageContainer.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageContainer.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageContainer.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageContainer.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageContainer.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageContainer.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageContainer.containerNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${storageContainer.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(storageContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${storageContainer.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(storageContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${storageContainer.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageContainer.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageContainer.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageContainer.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageContainer.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageContainer.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageContainer.containerNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageContainer.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageContainer.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageContainer.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
