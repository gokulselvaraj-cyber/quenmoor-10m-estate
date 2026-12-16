<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-retrocession-search: storage retrocession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Retrocession" />
</jsp:include>
<div class="qnm-page qnm-storage-retrocession">
  <h1>Storage Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Storage ref</th>
      <th>Vessel name</th>
      <th>Broker ref</th>
      <th>Quantity</th>
      <th>Updated ts</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageRetrocession.retrocessionNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRetrocession.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRetrocession.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRetrocession.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageRetrocession.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageRetrocession.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.retrocessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRetrocession.createdTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRetrocession.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-retrocession.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRetrocession.vesselName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRetrocession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageRetrocession.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.retrocessionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRetrocession.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRetrocession.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(storageRetrocession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${storageRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageRetrocession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageRetrocession.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageRetrocession.retrocessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.retrocessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageRetrocession.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageRetrocession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageRetrocession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(storageRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${storageRetrocession.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-retrocession.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageRetrocession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRetrocession.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRetrocession.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRetrocession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-retrocession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
