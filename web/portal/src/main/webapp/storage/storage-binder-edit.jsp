<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-binder-edit: storage binder ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Binder" />
</jsp:include>
<div class="qnm-page qnm-storage-binder">
  <h1>Storage Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Storage ref</th>
      <th>Cancelled flag</th>
      <th>Peril code</th>
      <th>Lien flag</th>
      <th>Contact email</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageBinder.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-binder.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBinder.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBinder.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageBinder.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${storageBinder.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-binder.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageBinder.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-binder.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageBinder.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-binder.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBinder.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBinder.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageBinder.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-binder.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageBinder.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBinder.binderNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageBinder.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageBinder.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-binder.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBinder.binderNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageBinder.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-binder.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBinder.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBinder.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
