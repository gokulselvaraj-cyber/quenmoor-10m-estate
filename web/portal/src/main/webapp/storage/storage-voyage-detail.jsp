<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-voyage-detail: storage voyage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Voyage" />
</jsp:include>
<div class="qnm-page qnm-storage-voyage">
  <h1>Storage Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Storage ref</th>
      <th>Approved flag</th>
      <th>Deductible amount</th>
      <th>Insured name</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageVoyage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageVoyage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageVoyage.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageVoyage.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-voyage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageVoyage.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-voyage.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageVoyage.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-voyage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageVoyage.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageVoyage.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageVoyage.voyageNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-voyage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageVoyage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageVoyage.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVoyage.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-voyage.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageVoyage.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-voyage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(storageVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${storageVoyage.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-voyage.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVoyage.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageVoyage.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVoyage.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-voyage.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVoyage.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVoyage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVoyage.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-voyage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-voyage.voyage-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
