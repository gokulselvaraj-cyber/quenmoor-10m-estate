<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-insured-search: storage insured before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Insured" />
</jsp:include>
<div class="qnm-page qnm-storage-insured">
  <h1>Storage Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Storage ref</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Updated ts</th>
      <th>Quantity</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${storageInsured.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-insured.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(storageInsured.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${storageInsured.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageInsured.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageInsured.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInsured.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(storageInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInsured.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.insured-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
