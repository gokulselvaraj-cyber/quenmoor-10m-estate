<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-insured-edit: storage insured for sanction screening --%>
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
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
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
  <c:choose>
    <c:when test="${storageInsured.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInsured.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInsured.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${storageInsured.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInsured.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${storageInsured.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInsured.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInsured.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInsured.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInsured.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-insured.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageInsured.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-insured.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInsured.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInsured.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInsured.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
