<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-salvage-summary: storage salvage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Salvage" />
</jsp:include>
<div class="qnm-page qnm-storage-salvage">
  <h1>Storage Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Storage ref</th>
      <th>Cargo class</th>
      <th>Deductible amount</th>
      <th>Currency code</th>
      <th>Surveyor ref</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageSalvage.salvageNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-salvage.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageSalvage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(storageSalvage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${storageSalvage.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-salvage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageSalvage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageSalvage.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-salvage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageSalvage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${storageSalvage.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageSalvage.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-salvage.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageSalvage.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-salvage.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageSalvage.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-salvage.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSalvage.storageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-salvage.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${storageSalvage.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-salvage.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSalvage.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-salvage.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSalvage.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSalvage.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-salvage.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageSalvage.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-salvage.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageSalvage.salvageNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageSalvage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageSalvage.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSalvage.currencyCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
