<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-commission-search: storage commission after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Commission" />
</jsp:include>
<div class="qnm-page qnm-storage-commission">
  <h1>Storage Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Storage ref</th>
      <th>Created ts</th>
      <th>Status code</th>
      <th>Quantity</th>
      <th>Vessel name</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageCommission.storageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCommission.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageCommission.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-commission.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-commission.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageCommission.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCommission.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCommission.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCommission.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-commission.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.commissionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.commission-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageCommission.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCommission.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCommission.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCommission.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCommission.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCommission.commissionNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
